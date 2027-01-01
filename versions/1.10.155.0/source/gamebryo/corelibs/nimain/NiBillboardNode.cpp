#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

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

void NiBillboardNode::LoadBinary(NiStream &kStream) {
    NiNode::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uFlags);
}

void NiBillboardNode::LinkObject(NiStream &kStream) {
    NiNode::LinkObject(kStream);
}

bool NiBillboardNode::RegisterStreamables(NiStream &kStream) {
    return NiNode::RegisterStreamables(kStream);
}

void NiBillboardNode::SaveBinary(NiStream &kStream) {
    NiNode::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
}

bool NiBillboardNode::IsEqual(NiObject *pkObject) {
    if (!NiNode::IsEqual(pkObject))
        return false;
    if ((m_uFlags & 7) != (static_cast<NiBillboardNode *>(pkObject)->m_uFlags & 7))
        return false;
    return true;
}
