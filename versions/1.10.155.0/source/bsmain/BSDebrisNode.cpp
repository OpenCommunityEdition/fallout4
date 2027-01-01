#include "bsmain/bsdebrisnode.h"
#include "bsmain/bsrangenode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void BSDebrisNode::CopyMembers(BSDebrisNode *pDest, NiCloningProcess &arCloneData) {
    BSRangeNode::CopyMembers(pDest, arCloneData);
}

void BSDebrisNode::LoadBinary(NiStream &arStream) {
    BSRangeNode::LoadBinary(arStream);
}

void BSDebrisNode::LinkObject(NiStream &arStream) {
    BSRangeNode::LinkObject(arStream);
}

void BSDebrisNode::SaveBinary(NiStream &arStream) {
    BSRangeNode::SaveBinary(arStream);
}

bool BSDebrisNode::IsEqual(NiObject *apObject) {
    return BSRangeNode::IsEqual(apObject);
}

namespace CreateNS_BSDebrisNode {

NiObject *Create() {
    return BSDebrisNode::CreateObject();
}

}  // namespace CreateNS_BSDebrisNode
