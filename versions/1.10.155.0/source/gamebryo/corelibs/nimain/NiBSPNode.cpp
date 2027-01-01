#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibspnode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiBSPNode::UpdateWorldData(NiUpdateData *apData) {
    NiAVObject::UpdateWorldData(apData);
    UpdateWorldPlane();
}

void NiBSPNode::CopyMembers(NiBSPNode *pDest, NiCloningProcess &kCloning) {
    NiNode::CopyMembers(pDest, kCloning);
    pDest->m_kModelPlane.m_kNormal = m_kModelPlane.m_kNormal;
    pDest->m_kModelPlane.m_fConstant = m_kModelPlane.m_fConstant;
}

namespace CreateNS_NiBSPNode {

NiObject *Create() {
    return NiBSPNode::CreateObject();
}

}  // namespace CreateNS_NiBSPNode

void NiBSPNode::LoadBinary(NiStream &stream) {
    NiNode::LoadBinary(stream);
    m_kModelPlane.LoadBinary(stream);
}

void NiBSPNode::LinkObject(NiStream &stream) {
    NiNode::LinkObject(stream);
}

bool NiBSPNode::RegisterStreamables(NiStream &stream) {
    return NiNode::RegisterStreamables(stream);
}

void NiBSPNode::SaveBinary(NiStream &stream) {
    NiNode::SaveBinary(stream);
    m_kModelPlane.SaveBinary(stream);
}

bool NiBSPNode::IsEqual(NiObject *pObject) {
    if (!NiNode::IsEqual(pObject))
        return false;
    if (m_kModelPlane.m_kNormal.x != static_cast<NiBSPNode *>(pObject)->m_kModelPlane.m_kNormal.x
        || m_kModelPlane.m_kNormal.y != static_cast<NiBSPNode *>(pObject)->m_kModelPlane.m_kNormal.y
        || m_kModelPlane.m_kNormal.z != static_cast<NiBSPNode *>(pObject)->m_kModelPlane.m_kNormal.z
        || m_kModelPlane.m_fConstant != static_cast<NiBSPNode *>(pObject)->m_kModelPlane.m_fConstant)
        return false;
    return true;
}
