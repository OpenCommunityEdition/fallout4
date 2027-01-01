#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiBound NiAVObject::NullBoundS;

NiAVObject::~NiAVObject() {
    if (m_spCollisionObject)
        m_spCollisionObject->SetSceneGraphObject(0);
    m_spCollisionObject = 0;
}

void NiAVObject::AttachParent(NiNode *pkParent) {
    if (m_pkParent)
        m_pkParent->DetachChild(this);
    m_pkParent = pkParent;
}

void NiAVObject::DetachParent() {
    m_pkParent = 0;
}

void NiAVObject::SetMaterialNeedsUpdate(bool) {
}

void NiAVObject::SetDefaultMaterialNeedsUpdateFlag(bool) {
}

void NiAVObject::UpdateTransforms(NiUpdateData &arData) {
    UpdateWorldData(&arData);
}

void NiAVObject::PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData) {
    m_pkParent = pEventualParent;
    UpdateDownwardPass(arData, 0);
    m_pkParent = 0;
}

void NiAVObject::PostAttachUpdate() {
    NiUpdateData kUpdateData;
    UpdateTransformAndBounds(kUpdateData);
    m_pkParent->UpdateUpwardPass(kUpdateData);
}

void NiAVObject::PerformOp(PerformOpFunc &arOperation) {
    arOperation(this);
}

void NiAVObject::UpdateControllers(NiUpdateData &arData) {
    if (arData.GetFlag(1)) {
        for (NiTimeController *pkControl = m_spControllers; pkControl; pkControl = pkControl->GetNext())
            pkControl->Update(arData);
    }
}

bool NiAVObject::HasTransformController() const {
    NiTimeController *pkCtrl = m_spControllers;
    if (pkCtrl) {
        do {
            if (pkCtrl->IsTransformController())
                return true;
            pkCtrl = pkCtrl->GetNext();
        } while (pkCtrl);
    }
    return false;
}

void NiAVObject::OnVisible(NiCullingProcess &) {
}

NiAVObject *NiAVObject::GetObjectByName(const BSFixedString &kName) {
    return operator==(m_kName, kName) ? this : 0;
}

void NiAVObject::CopyTransforms(const NiAVObject *pkSrc) {
    m_kLocal = pkSrc->m_kLocal;
    m_kWorld = pkSrc->m_kWorld;
}

void NiAVObject::ProcessClone(NiCloningProcess &kCloning) {
    NiObjectNET::ProcessClone(kCloning);
    if (m_spCollisionObject)
        m_spCollisionObject->ProcessClone(kCloning);
}

void NiAVObject::LinkObject(NiStream &kStream) {
    NiObjectNET::LinkObject(kStream);
    NiObject *pObjectFromLinkID = kStream.GetObjectFromLinkID();
    m_spCollisionObject = static_cast<NiCollisionObject *>(pObjectFromLinkID);
    if (m_spCollisionObject)
        m_spCollisionObject->Convert(kStream.GetFileVersion(), 0);
}

bool NiAVObject::RegisterStreamables(NiStream &kStream) {
    if (!NiObjectNET::RegisterStreamables(kStream))
        return false;
    if (m_spCollisionObject)
        m_spCollisionObject->RegisterStreamables(kStream);
    return true;
}

void NiAVObject::SaveBinary(NiStream &kStream) {
    NiObjectNET::SaveBinary(kStream);
    unsigned int uflags = m_uFlags;
    NiBinaryStream *ostr = &kStream.Ostr();
    NiStreamSaveBinary(kStream, uflags);
    m_kLocal.m_Translate.SaveBinary(kStream);
    m_kLocal.m_Rotate.SaveBinary(kStream);
    ostr = &kStream.Ostr();
    NiStreamSaveBinary(kStream, m_kLocal.m_fScale);
    kStream.SaveLinkID(m_spCollisionObject);
}

bool NiAVObject::ShouldMandatoryUpdate() {
    bool bupdateNode = false;
    for (NiTimeController *pcontroller = m_spControllers; pcontroller && !bupdateNode; pcontroller = pcontroller->GetNext())
        bupdateNode = pcontroller->QMandatoryUpdate();
    return bupdateNode;
}

void NiAVObject::SetAppCulled(bool bAppCulled) {
    if ((static_cast<unsigned char>(m_uFlags) & 1) != bAppCulled) {
        if (bAppCulled)
            m_uFlags = m_uFlags | 1;
        else
            m_uFlags = m_uFlags & ~0x1;
        m_uFlags = m_uFlags | 0x20000000;
        if (GetParent()) {
            NiNode *pobj = GetParent();
            void *cur = pobj;
            unsigned __int64 uiValue;
            do {
                if (static_cast<NiAVObject *>(cur)->GetBit(0x20000000))
                    return;
                uiValue = static_cast<NiAVObject *>(cur)->m_uFlags >> 29;
                static_cast<NiAVObject *>(cur)->m_uFlags = static_cast<NiAVObject *>(cur)->m_uFlags | 0x20000000;
                cur = static_cast<NiAVObject *>(cur)->GetParent();
            } while (cur);
        }
    }
}

void NiAVObject::DetachFromScenegraph() {
    if (m_pkParent)
        m_pkParent->DetachChild(this);
}
