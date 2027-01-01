#include "bsshader/bsclearznode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitarray.h"
#endif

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

#ifdef BETAVERSION
void BSClearZNode::GetViewerStrings(NiTPrimitiveArray<const char *> *pStrings) {
    NiNode::GetViewerStrings(pStrings);
}
#endif
