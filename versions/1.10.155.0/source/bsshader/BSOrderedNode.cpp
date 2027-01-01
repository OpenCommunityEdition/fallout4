#include "bsmain/bsninode.h"
#include "bsshader/bsorderednode.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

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

void BSOrderedNode::LoadBinary(NiStream &kStream) {
    NiNode::LoadBinary(kStream);
    StaticBound.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, bHasStaticBound);
    SetFixedBound(bHasStaticBound && 0.0f != StaticBound.m_fRadius);
}

void BSOrderedNode::LinkObject(NiStream &kStream) {
    NiNode::LinkObject(kStream);
}

void BSOrderedNode::SaveBinary(NiStream &kStream) {
    NiNode::SaveBinary(kStream);
    StaticBound.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, bHasStaticBound);
}

bool BSOrderedNode::IsEqual(NiObject *pkObject) {
    bool bres = NiNode::IsEqual(pkObject);
    if (bres)
        bres = bHasStaticBound != static_cast<BSOrderedNode *>(pkObject)->bHasStaticBound ? false : bHasStaticBound ? StaticBound == static_cast<BSOrderedNode *>(pkObject)->StaticBound : true;
    return bres;
}
