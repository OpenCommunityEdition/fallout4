#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiBillboardNode::OnVisible(NiCullingProcess &kCuller) {
    if (kCuller.QCameraRelatedUpdates())
        RotateToCamera(kCuller.GetCamera());
    NiNode::OnVisible(kCuller);
}

void NiBillboardNode::CopyMembers(NiBillboardNode *pkDest, NiCloningProcess &kCloning) {
    NiNode::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
}

namespace CreateNS_NiBillboardNode {

NiObject *Create() {
    return NiBillboardNode::CreateObject();
}

}  // namespace CreateNS_NiBillboardNode

void NiBillboardNode::LinkObject(NiStream &kStream) {
    NiNode::LinkObject(kStream);
}

bool NiBillboardNode::RegisterStreamables(NiStream &kStream) {
    return NiNode::RegisterStreamables(kStream);
}
