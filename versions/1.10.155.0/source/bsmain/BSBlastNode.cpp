#include "bsmain/bsblastnode.h"
#include "bsmain/bsrangenode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void BSBlastNode::CopyMembers(BSBlastNode *pDest, NiCloningProcess &arCloneData) {
    BSRangeNode::CopyMembers(pDest, arCloneData);
}

void BSBlastNode::LoadBinary(NiStream &arStream) {
    BSRangeNode::LoadBinary(arStream);
}

void BSBlastNode::LinkObject(NiStream &arStream) {
    BSRangeNode::LinkObject(arStream);
}

void BSBlastNode::SaveBinary(NiStream &arStream) {
    BSRangeNode::SaveBinary(arStream);
}

bool BSBlastNode::IsEqual(NiObject *apObject) {
    return BSRangeNode::IsEqual(apObject);
}

namespace CreateNS_BSBlastNode {

NiObject *Create() {
    return BSBlastNode::CreateObject();
}

}  // namespace CreateNS_BSBlastNode
