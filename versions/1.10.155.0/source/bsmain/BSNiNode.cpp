#include "bsmain/bsninode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"

BSNiNode::BSNiNode() : NiNode(0) {}

BSNiNode::~BSNiNode() {}

void BSNiNode::CopyMembers(BSNiNode *pDest, NiCloningProcess &arCloneData) {
    NiNode::CopyMembers(pDest, arCloneData);
}
