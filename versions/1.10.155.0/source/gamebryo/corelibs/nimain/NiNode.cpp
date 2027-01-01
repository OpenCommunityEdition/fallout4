#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"

void NiNode::UpdateUpwardPass(NiUpdateData &arData) {
    NiNode *pParent = GetParent();
    UpdateWorldBound();
    if (pParent)
        pParent->UpdateUpwardPass(arData);
}

namespace CreateNS_NiNode {

NiObject *Create() {
    return NiNode::CreateObject();
}

}  // namespace CreateNS_NiNode
