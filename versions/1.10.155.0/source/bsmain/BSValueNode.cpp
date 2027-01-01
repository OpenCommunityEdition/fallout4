#include "bsmain/bsninode.h"
#include "bsmain/bsparticlesystemmanager.h"
#include "bsmain/bsvaluenode.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void BSValueNode::ReserveAssociatedObject(NiObject *apObject) {
    spReservedObject = apObject;
}

void BSValueNode::CopyMembers(BSValueNode *pDest, NiCloningProcess &arCloneData) {
    BSNiNode::CopyMembers(pDest, arCloneData);
    pDest->iValue = iValue;
    pDest->m_uFlags = m_uFlags;
    pDest->spReservedObject = spReservedObject;
}

void BSValueNode::LoadBinary(NiStream &arStream) {
    NiNode::LoadBinary(arStream);
    int iValue2;
    NiStreamLoadBinary(arStream, iValue2);
    iValue = iValue2;
    NiStreamLoadBinary(arStream, m_uFlags);
}

void BSValueNode::LinkObject(NiStream &arStream) {
    NiNode::LinkObject(arStream);
}

void BSValueNode::SaveBinary(NiStream &arStream) {
    NiNode::SaveBinary(arStream);
    int iValue2 = iValue;
    NiStreamSaveBinary(arStream, iValue2);
    NiStreamSaveBinary(arStream, m_uFlags);
}

bool BSValueNode::IsEqual(NiObject *apObject) {
    bool bres = NiNode::IsEqual(apObject);
    if (bres) {
        if (iValue == static_cast<BSValueNode *>(apObject)->iValue && m_uFlags == static_cast<BSValueNode *>(apObject)->m_uFlags)
            return true;
        bres = false;
    }
    return bres;
}

namespace CreateNS_BSValueNode {

NiObject *Create() {
    return BSValueNode::CreateObject();
}

}  // namespace CreateNS_BSValueNode

void BSValueNode::UpdateWorldData(NiUpdateData *apData) {
    NiAVObject::UpdateWorldData(apData);
    if (m_uFlags.GetBit(1))
        m_kWorld.m_Rotate = NiMatrix3::IDENTITY;
}

void BSValueNode::SetAppCulled(bool bAppCulled) {
    NiAVObject::SetAppCulled(bAppCulled);
    if (!bAppCulled)
        BSParticleSystemManager::GetMasterParticleSystemManager()->AddEmitter(iValue, this);
    unsigned int uicurChild = 0;
    bool bResult = false;
    while (!bResult) {
        if (uicurChild >= GetArrayCount()) {
            bResult = true;
        } else {
            NiAVObject *pchild = m_kChildren.GetAt(uicurChild);
            if (pchild && pchild->IsLight())
                pchild->SetAppCulled(bAppCulled);
            ++uicurChild;
        }
    }
}
