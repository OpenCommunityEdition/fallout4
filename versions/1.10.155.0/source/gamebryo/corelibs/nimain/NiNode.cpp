#include <intrin.h>
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

void NiNode::InsertChildAt(unsigned int i, NiAVObject *pkChild) {
    if (pkChild) {
        pkChild->IncRefCount();
        pkChild->AttachParent(this);
        NiAVObject *outputValue1 = pkChild;
        pkChild->IncRefCount();
        m_kChildren.InsertAt(i, *reinterpret_cast<const NiPointer<NiAVObject> *>(&outputValue1));
        pkChild->DecRefCount();
        pkChild->DecRefCount();
    }
}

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
