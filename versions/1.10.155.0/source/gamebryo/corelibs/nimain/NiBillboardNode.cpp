#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiBillboardNode::OnVisible(NiCullingProcess &kCuller) {
    if (kCuller.QCameraRelatedUpdates())
        RotateToCamera(kCuller.GetCamera());
    NiNode::OnVisible(kCuller);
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
