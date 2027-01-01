#include "bsshader/bsclearznode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"

BSClearZNode::BSClearZNode() : NiNode(0) {
    bChangeFarClip = false;
    bChangeNearClip = false;
    fNearClip = 100.0f;
    fFarClip = 283840.0f;
}

BSClearZNode::~BSClearZNode() {
    bChangeFarClip = false;
    bChangeNearClip = false;
    fNearClip = 100.0f;
    fFarClip = 283840.0f;
}

void BSClearZNode::CopyMembers(BSClearZNode *pDest, NiCloningProcess &arCloneData) {
    NiNode::CopyMembers(pDest, arCloneData);
}
