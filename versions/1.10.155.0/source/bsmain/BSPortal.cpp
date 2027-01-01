#include "bsmain/bsportal.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"

void BSPortal::CopyMembers(BSPortal *apPortal, NiCloningProcess &arCloningProcess) {
    apPortal->pMultiBoundRoom[0] = pMultiBoundRoom[0];
    apPortal->pMultiBoundRoom[1] = pMultiBoundRoom[1];
}

void BSPortalSharedNode::CopyMembers(BSPortalSharedNode *apPortalSharedNode, NiCloningProcess &arCloningProcess) {}
