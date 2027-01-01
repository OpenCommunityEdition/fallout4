#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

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

void NiNode::LoadBinary(NiStream &kStream) {
    NiAVObject::LoadBinary(kStream);
    kStream.ReadMultipleLinkIDs();
    if (kStream.m_BSStreamHeader.uiVersion < 107)
        kStream.ReadMultipleLinkIDs();
    SetPickOff(false);
}
