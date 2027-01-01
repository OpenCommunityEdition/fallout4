#include "bsmain/bsninode.h"
#include "bsmain/bsvaluenode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void BSValueNode::ReserveAssociatedObject(NiObject *apObject) {
    spReservedObject = apObject;
}

void BSValueNode::CopyMembers(BSValueNode *pDest, NiCloningProcess &arCloneData) {
    BSNiNode::CopyMembers(pDest, arCloneData);
    pDest->iValue = iValue;
    pDest->m_uFlags = m_uFlags;
    pDest->spReservedObject = spReservedObject;
}

void BSValueNode::LinkObject(NiStream &arStream) {
    NiNode::LinkObject(arStream);
}

namespace CreateNS_BSValueNode {

NiObject *Create() {
    return BSValueNode::CreateObject();
}

}  // namespace CreateNS_BSValueNode
