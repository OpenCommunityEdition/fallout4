#include "bsmain/bsninode.h"
#include "bsshader/bsorderednode.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSOrderedNode::~BSOrderedNode() {}

void BSOrderedNode::UpdateDownwardPass(NiUpdateData &arUpdateData, unsigned int auFlags) {
    NiNode::UpdateDownwardPass(arUpdateData, auFlags);
    UpdateOrderedBound();
}

void BSOrderedNode::UpdateSelectedDownwardPass(NiUpdateData &arUpdateData, unsigned int auFlags) {
    NiNode::UpdateSelectedDownwardPass(arUpdateData, auFlags);
    UpdateOrderedBound();
}

void BSOrderedNode::CopyMembers(BSOrderedNode *apDest, NiCloningProcess &arCloneData) {
    BSNiNode::CopyMembers(apDest, arCloneData);
    float fRadius = StaticBound.m_fRadius;
    apDest->StaticBound.m_kCenter = StaticBound.m_kCenter;
    apDest->StaticBound.m_fRadius = fRadius;
    apDest->bHasStaticBound = bHasStaticBound;
}

namespace CreateNS_BSOrderedNode {

NiObject *Create() {
    return BSOrderedNode::CreateObject();
}

}  // namespace CreateNS_BSOrderedNode

void BSOrderedNode::LinkObject(NiStream &kStream) {
    NiNode::LinkObject(kStream);
}
