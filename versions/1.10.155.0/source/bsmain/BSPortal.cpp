#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsportal.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"

void BSPortal::CopyMembers(BSPortal *apPortal, NiCloningProcess &arCloningProcess) {
    apPortal->pMultiBoundRoom[0] = pMultiBoundRoom[0];
    apPortal->pMultiBoundRoom[1] = pMultiBoundRoom[1];
}

BSPortalSharedNode::BSPortalSharedNode(BSPortal *apPortal) : NiNode(0) {
    m_uFlags.SetBit(true, 0x2800);
    pPortal = apPortal;
}

void BSPortalSharedNode::CopyMembers(BSPortalSharedNode *apPortalSharedNode, NiCloningProcess &arCloningProcess) {}

bool BSPortal::AnyRoomsVisible() const {
    bool ivisible = false;
    BSMultiBoundRoom *proom = QMultiBoundRoomLeft();
    if (proom) {
        ivisible = proom->QCullResult() == BSMultiBoundShape::BS_CULL_VISIBLE;
    }
    proom = QMultiBoundRoomRight();
    if (proom) {
        ivisible |= proom->QCullResult() == BSMultiBoundShape::BS_CULL_VISIBLE;
    }
    return ivisible;
}
